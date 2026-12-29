#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/NameManager.cpp.h"

namespace Serialization {

static const unsigned int CurrentVersion_Game_NameManager = 1;

// Linux XP2 RVA 0x29ff7f0
OStream& operator<<(OStream& stream, const GameCore::Game::NameManager& value) {
    stream << CurrentVersion_Game_NameManager;
    stream << value.m_UsedCityNames;
    return stream;
}

// Linux XP2 RVA 0x29ff830
IStream& operator>>(IStream& stream, GameCore::Game::NameManager& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_UsedCityNames;
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.parts/UnsortedUnique.inl"

namespace String { static bool IsNullOrEmpty(const char * text); }
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/NameManager.cpp.h"

#include <algorithm>
#include <tuple>

namespace GameCore::Game {

uint NameManager::ms_uiComponentIndex = ~0u;
uint NameManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ff930
GameCore::Game::NameManager * NameManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Game_NameManager.cpp"),
                0x59, 0x33, 0) NameManager;
}

// Linux XP2 RVA 0x29ff9a0
NameManager::NameManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("GameNameManager"), AutoVariable::GetSyncManager()),
      m_bSkipContinentSearches(false),
      m_UsedCityNames(AutoVariableString("m_UsedCityNames"), m_syncArchive),
      m_UnitNameParts() {
    const GameCore::Player::ComponentID componentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_NAMEMANAGER);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x29ff870
const GameCore::Game::NameManager & NameManager::Get() {
    return *static_cast<const NameManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff890
GameCore::Game::NameManager & NameManager::Edit() {
    return *static_cast<NameManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff8b0
void NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29ffca0
void NameManager::Uninitialize() {
    m_UsedCityNames.edit().clear();
    m_UnitNameParts.clear();
    m_bSkipContinentSearches = false;
}

// Linux XP2 RVA 0x29ffad0
void NameManager::Initialize(GameCore::Game::IInstance * parent) {
    m_pkParent = parent;
    GameCore::Context::Instance * context = GameCore::Context::Globals::GetContext();
    Database::IDatabaseConnection1 * db = context->GetGameplayDatabase();
    const char * sqlHasContinents = "SELECT 1 FROM CityNames WHERE ContinentType IS NOT NULL LIMIT 1";
    Database::QueryPtr query(db->Query(sqlHasContinents, -1));
    if (query) {
        m_bSkipContinentSearches = true;
        if (query->Step()) m_bSkipContinentSearches = false;
    }
    m_UsedCityNames.edit().clear();

    if (db) {
        const char * sqlUnitNames = "Select NameType, TextKey from UnitNames order by ID";
        Database::QueryPtr q(db->Query(sqlUnitNames, -1));
        if (q) {
            while (q->Step()) {
                const char * szPart = q->GetText(0);
                const char * szTextKey = q->GetText(1);
                if (szPart && szTextKey) {
                    m_UnitNameParts.push_back(std::tuple<uint, GameCore::LocalizationString>(
                        GameCore::Utilities::MakeHash(szPart), szTextKey));
                }
            }
        }
    }
    using UnitNamePart = std::tuple<uint, GameCore::LocalizationString>;
    ASL::StdLib::Sort::sort(m_UnitNameParts.begin(), m_UnitNameParts.end(),
        [](const UnitNamePart & lhs, const UnitNamePart & rhs) { return std::get<0>(lhs) < std::get<0>(rhs); });
}

// Linux XP2 RVA 0x29ffd10
void NameManager::Reset() {
    GameCore::Game::IInstance * parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x29ffd40
void NameManager::GenerateCityName(const GameCore::Player::Instance & player, bool isCapital,
                                   const GameCore::PlotCoord & location,
                                   GameCore::LocalizationString & name) {
    const GameCore::Configuration::Player::Instance & playerConfig = player.GetConfiguration();
    const char * szCivilization = playerConfig.GetCivilizationTypeName(false);
    const char * szLeader = playerConfig.GetLeaderTypeName(false);
    const char * szContinentType = nullptr;
    const GameCore::Map::Plot::Instance * plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    if (plot) {
        const GameCore::ContinentTypes continent = plot->GetContinentType();
        if (continent != GameCore::ContinentTypes(-1)) {
            const auto * definition = GameCore::Definitions::GetContinentDefinitions().At(
                static_cast<uint32_t>(continent));
            if (definition) szContinentType = definition->GetContinentType();
        }
    }
    int32_t randomDepth = 10;
    const auto * civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
        static_cast<uint32_t>(playerConfig.GetCivilizationTypeID()));
    if (civilization) randomDepth = civilization->GetRandomCityNameDepth();
    if (!GenerateCityName(szCivilization, szLeader, szContinentType, isCapital, randomDepth, name))
        name = "LOC_CITY_NAME_BLANK";
}

// Linux XP2 RVA 0x29ffe40
bool NameManager::GenerateCityName(const char * civilization, const char * leader,
                                   const char * continent, bool isCapital, int32_t randomDepth,
                                   GameCore::LocalizationString & cityName) {
    GameCore::Context::Instance * context = GameCore::Context::Globals::GetContext();
    Database::IDatabaseConnection1 * db = context->GetGameplayDatabase();
    if (FindCapitalCityName(db, isCapital, civilization, leader, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }

    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> possibleNames;
    GetPossibleCityNames(db, civilization, leader, continent, possibleNames);
    RemoveDuplicates(possibleNames);
    RemoveCityNamesInUse(possibleNames);
    if (PickWeightedRandomName(possibleNames, randomDepth, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }
    if (GetFirstUnusedCivilizationCityName(db, continent, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x29fff70
bool NameManager::FindCapitalCityName(Database::IDatabaseConnection1 * db, bool isCapital,
                                      const char * civilization, const char * leader,
                                      GameCore::LocalizationString & name) {
    if (isCapital && !String::IsNullOrEmpty(civilization) && !String::IsNullOrEmpty(leader)) {
        GameCore::LocalizationString capital;
        Database::QueryPtr query(db->Query(("SELECT CapitalName from CivilizationLeaders where CivilizationType = ? AND LeaderType = ? LIMIT 1"), -1));
        if (query) {
            query->BindText(1, civilization, -1);
            query->BindText(2, leader, -1);
            if (query->Step()) capital = query->GetText(0);
            query->Reset();
        }
        if (capital.GetLength() == 0) {
            Database::QueryPtr query(db->Query(("SELECT CapitalName from CivilizationLeaders where CivilizationType = ? LIMIT 1"), -1));
            if (query > 0) {
                query->BindText(1, civilization, -1);
                if (query->Step()) capital = query->GetText(0);
                query->Reset();
            }
        }
        if (!CityNameWasUsed(capital)) {
            name = capital;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a00150
void NameManager::MarkCityNamedAsUsed(const GameCore::LocalizationString & cityName) {
    if (CityNameWasUsed(cityName)) return;
    m_UsedCityNames.edit().push_back(cityName);
}

// Linux XP2 RVA 0x2a00190
void NameManager::GetPossibleCityNames(Database::IDatabaseConnection1 * db, const char * civilization,
                                       const char * leader, const char * continent,
                                       ::Types::Vector<GameCore::LocalizationString,
                                                     ::Types::LinearAlloc::Default<1, 0>> & names) {
    const char * sqlFindByCivilization =
        "SELECT CityName from CityNames where CivilizationType = ? and (LeaderType IS NULL OR LeaderType = ?) ORDER BY SortIndex";
    const char * sqlFindByCivilizationAndContinent =
        "SELECT CityName from CityNames where CivilizationType = ? and (LeaderType IS NULL OR LeaderType = ?) and (ContinentType IS NULL OR ContinentType = ?) ORDER BY SortIndex";
    const char * sqlFindByContinent =
        "SELECT CityName from CityNames where CivilizationType IS NULL and LeaderType IS NULL and (ContinentType IS NULL OR ContinentType = ?) ORDER BY SortIndex";

    if (!m_bSkipContinentSearches) {
        Database::QueryPtr qFindByCivilizationAndContinent(db->Query(sqlFindByCivilizationAndContinent, -1));
        if (qFindByCivilizationAndContinent) {
            qFindByCivilizationAndContinent->BindText(1, civilization, -1);
            qFindByCivilizationAndContinent->BindText(2, leader, -1);
            qFindByCivilizationAndContinent->BindText(3, continent, -1);
            while (qFindByCivilizationAndContinent->Step()) {
                const char * szCityName = qFindByCivilizationAndContinent->GetText(0);
                names.push_back(szCityName);
            }
            qFindByCivilizationAndContinent->Reset();
        }

        Database::QueryPtr qFindByContinent(db->Query(sqlFindByContinent, -1));
        if (qFindByContinent) {
            qFindByContinent->BindText(1, continent, -1);
            while (qFindByContinent->Step()) {
                const char * szCityName = qFindByContinent->GetText(0);
                names.push_back(szCityName);
            }
            qFindByContinent->Reset();
        }
    }

    Database::QueryPtr qFindByCivilization(db->Query(sqlFindByCivilization, -1));
    if (qFindByCivilization) {
        qFindByCivilization->BindText(1, civilization, -1);
        qFindByCivilization->BindText(2, leader, -1);
        while (qFindByCivilization->Step()) {
            const char * szCityName = qFindByCivilization->GetText(0);
            names.push_back(szCityName);
        }
        qFindByCivilization->Reset();
    }
}

// Linux XP2 RVA 0x2a00500
bool NameManager::PickWeightedRandomName(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & collection,
    int32_t maxRandomDepth, GameCore::LocalizationString & name) {
    if (maxRandomDepth <= 0) return false;
    const size_t depth = static_cast<size_t>(maxRandomDepth);
    if (collection.size() > depth) collection.resize(depth);
    return PickWeightedRandomName(collection, name);
}

// Linux XP2 RVA 0x2a00570
bool NameManager::GetFirstUnusedCivilizationCityName(Database::IDatabaseConnection1 * db,
                                                      const char * continent,
                                                      GameCore::LocalizationString & name) {
    GameCore::LocalizationString cityName;
    if (!m_bSkipContinentSearches) {
        const char * sqlFindAnyByContinent =
            "SELECT CityName from CityNames where ContinentType = ? ORDER BY SortIndex";
        Database::QueryPtr qFindAnyByContinent(db->Query(sqlFindAnyByContinent, -1));
        if (qFindAnyByContinent) {
            qFindAnyByContinent->BindText(1, continent, -1);
            while (qFindAnyByContinent->Step()) {
                cityName = qFindAnyByContinent->GetText(0);
                if (!CityNameWasUsed(cityName)) {
                    name = cityName;
                    return true;
                }
            }
            qFindAnyByContinent->Reset();
        }
    }

    const char * sqlFindByCivilization =
        "SELECT CityName from CityNames where CivilizationType = ? ORDER By SortIndex";
    Database::QueryPtr qFindByCivilization(db->Query(sqlFindByCivilization, -1));
    if (qFindByCivilization) {
        GameCore::Game::Instance * pGame = static_cast<GameCore::Game::Instance *>(m_pkParent);
        GameCore::Player::Manager & playerManager = pGame->GetPlayerManager();
        const auto & wasEverAliveCivilizations = playerManager.GetWasEverAliveMajors();
        ::Types::Vector<GameCore::CivilizationTypes, ::Types::LinearAlloc::Default<1, 0>> everAliveCivHashes;
        for (GameCore::Player::Instance * const & civ : wasEverAliveCivilizations) {
            const GameCore::CivilizationTypes civHash = civ->GetConfiguration().GetCivilizationTypeID();
            everAliveCivHashes.push_back(civHash);
        }

        const auto & civilizations = GameCore::Definitions::GetCivilizationDefinitions();
        for (const auto& civ : civilizations) {
            const GameCore::CivilizationTypes hash = GameCore::CivilizationTypes(civ->GetTypeHash());
            if (std::find(everAliveCivHashes.begin(), everAliveCivHashes.end(), hash) != everAliveCivHashes.end())
                continue;
            qFindByCivilization->BindText(1, civ->GetCivilizationType(), -1);
            while (qFindByCivilization->Step()) {
                cityName = qFindByCivilization->GetText(0);
                if (!CityNameWasUsed(cityName)) {
                    name = cityName;
                    return true;
                }
            }
            qFindByCivilization->Reset();
        }
    }

    const char * sqlFindAny = "SELECT CityName from CityNames ORDER BY SortIndex";
    Database::QueryPtr qFindAny(db->Query(sqlFindAny, -1));
    if (qFindAny) {
        qFindAny->BindText(1, continent, -1);
        while (qFindAny->Step()) {
            cityName = qFindAny->GetText(0);
            if (!CityNameWasUsed(cityName)) {
                name = cityName;
                return true;
            }
        }
        qFindAny->Reset();
    }
    return false;
}

// Linux XP2 RVA 0x2a00980
bool NameManager::CityNameWasUsed(const GameCore::LocalizationString & cityName) const {
    if (cityName.GetLength() != 0) {
        const auto & collection = m_UsedCityNames.get();
        const auto it = std::find_if(collection.cbegin(), collection.cend(), [&cityName](
            const GameCore::LocalizationString & name) { return name == cityName; });
        return it != collection.cend();
    }
    return false;
}

// Linux XP2 RVA 0x2a00aa0
void NameManager::MarkCityNamedAsUnused(const GameCore::LocalizationString & cityName) {
    if (cityName.GetLength() == 0) return;
    auto & collection = m_UsedCityNames.edit();
    const auto it = std::find_if(collection.begin(), collection.end(), [&cityName](
        const GameCore::LocalizationString & name) { return name == cityName; });
    if (it != collection.end()) collection.erase(it);
}

// Linux XP2 RVA 0x2a00b40
bool NameManager::PickWeightedRandomName(
    const ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & collection,
    GameCore::LocalizationString & name) {
    const unsigned int size = collection.size();
    if (size != 0) {
        GameCore::Random::RandomNumberDelegate rand_function = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(m_pkParent),
            &GameCore::Game::Instance::GetRandNum);
        GameCore::Utilities::WeightedVector<unsigned int, 25> randomPool;
        unsigned int weight = size;
        for (unsigned int index = 0; index < size; ++index) {
            randomPool.push_back(index, static_cast<int>(weight));
            --weight;
        }
        const unsigned int uiChoice = randomPool.ChooseByWeight(&rand_function, "Choosing a City Name");
        name = collection[uiChoice];
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a00c30
bool NameManager::GetUnitNamePart(const GameCore::Unit::Instance & unit, uint part,
                                  GameCore::LocalizationString & out,
                                  GameCore::Random::RandomNumberDelegate rndFcn) {
    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        using UnitNamePart = std::tuple<uint, GameCore::LocalizationString>;
        const auto range = std::equal_range(m_UnitNameParts.begin(), m_UnitNameParts.end(),
            UnitNamePart(part, GameCore::LocalizationString()),
            [](const UnitNamePart & lhs, const UnitNamePart & rhs) {
                return std::get<0>(lhs) < std::get<0>(rhs);
            });
#ifdef _WIN32
        const auto count = static_cast<unsigned short>(range.second - range.first);
        if (!count) return false;
#else
        // Clang 6 checks the low 16 bits of the element count before shifting.
        const auto bytes = reinterpret_cast<const char*>(range.second.base()) -
                           reinterpret_cast<const char*>(range.first.base());
        if ((bytes & 0xffff0) == 0) return false;
        const auto count = static_cast<unsigned short>(bytes >> 4);
#endif
        const unsigned short r = rndFcn(count, "NameManager::GetUnitNamePart");
        const UnitNamePart & value = range.first[r];
        out = std::get<1>(value);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a00d20
uint NameManager::GetUnitNamePrefix(const GameCore::Unit::Instance & unit) {
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    if (unitDefinition) {
        const uint promotionHash = unitDefinition->GetPromotionClassHash();
        if (promotionHash == 0xf3d8b4e2) return 0x5bf076e1;
        else if (promotionHash == 0xf8a352ea) return 0x3c911ac4;
        else if (promotionHash == 0x0d3ca786) return 0xcf985825;
        else if (promotionHash == 0x7c2e488b) return 0x689c153d;
    }
    return 0x5ec7dee4;
}

// Linux XP2 RVA 0x2a00da0
uint NameManager::GetUnitNameSuffix(const GameCore::Unit::Instance & unit) {
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    uint result = 0x5f1e0fcd;
    if (unitDefinition) {
        const uint domainHash = unitDefinition->GetDomainHash();
        const uint promotionHash = unitDefinition->GetPromotionClassHash();
        if (domainHash == 0xb6e1baac) {
            switch (promotionHash) {
            case 0x30fa72c3: result = 0x597a3134; break;
            case 0xf3d8b4e2: result = 0x9558e8d2; break;
            case 0xf8a352ea: result = 0x7e225b79; break;
            case 0x0d3ca786: result = 0xb914a956; break;
            case 0x99e11a9f:
            case 0x1ccacbf9: result = 0xba51fd63; break;
            case 0x7c2e488b: result = 0x6945c414; break;
            case 0xf056b486:
            case 0x15780fde: result = 0x61ad12f2; break;
            }
        } else if (domainHash == 0x643eada3) {
            result = 0x1968f1d9;
        } else if (domainHash == 0x5397d46f) {
            result = 0xd866c6eb;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a00eb0
bool NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, uint prefix,
                                   uint suffix, GameCore::LocalizationString & out,
                                   GameCore::Random::RandomNumberDelegate rndFcn) {
    GameCore::LocalizationString base("LOC_UNITNAME_BASE_TEMPLATE");
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    if (unitDefinition && unitDefinition->GetPromotionClassHash() == 0xf3d8b4e2)
        base = "LOC_BANDNAME_BASE_TEMPLATE";

    GameCore::LocalizationString prefixName;
    GameCore::LocalizationString suffixName;
    bool result = GetUnitNamePart(unit, prefix, prefixName, rndFcn);
    if (result) result = GetUnitNamePart(unit, suffix, suffixName, rndFcn);
    if (result) out.Format("{%s << {%s} << {%s}}", base.c_str(), prefixName.c_str(), suffixName.c_str());
    return result;
}

// Linux XP2 RVA 0x2a01040
bool NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit,
                                   GameCore::LocalizationString & out,
                                   GameCore::Random::RandomNumberDelegate rndFcn) {
    const uint prefix = GetUnitNamePrefix(unit);
    const uint suffix = GetUnitNameSuffix(unit);
    return GenerateUnitName(unit, prefix, suffix, out, rndFcn);
}

} // namespace GameCore::Game

namespace String {
// Linux XP2 RVA 0x2a00970
static bool IsNullOrEmpty(const char * text) {
    return !text || !*text;
}
} // namespace String

#include "Reconstruction/inc/AutoVariableBodies.hpp"
