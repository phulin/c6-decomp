#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "FAutoArchive.hpp"
#include <EASTL/vector.h>
#include <memory>
#include "XP2/Types.hpp"

namespace GameCore::AI {

class EspionageManager {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const EspionageManager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, EspionageManager&);
    using EspionageArray = eastl::vector<std::unique_ptr<Espionage>>;
public:
    // XP2 declaration 0x20b9420
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    EspionageManager();
    ~EspionageManager();
    // XP2 declaration 0x20b9460
    EspionageManager(GameCore::AI::EspionageManager && rhs);
    // XP2 declaration 0x20b94a0
    GameCore::AI::EspionageManager & operator=(GameCore::AI::EspionageManager && rhs);
    void Initialize();
    bool empty() const;
    void Destroy();
    GameCore::AI::Espionage & GetEspionageAi(GameCore::PlayerTypes player);
    const GameCore::AI::Espionage & GetEspionageAi(GameCore::PlayerTypes player) const;
private:
    GameCore::AI::Espionage & AddEspionageAi(GameCore::PlayerTypes player);
    // XP2 declaration 0x20b9b60
    void RemoveEspionageAi(GameCore::PlayerTypes player);
public:
    void OnPlayerIntroduced(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x20b9be0
    // DWARF: static FAutoArchive * CreateMajorCivEspionage(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateMajorCivEspionage(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x20b9c70
    // DWARF: static bool DestroyMajorCivEspionage(FAutoArchiveHeader & destroyArchive);
    static bool DestroyMajorCivEspionage(::FAutoArchiveHeader & destroyArchive);
private:
    EspionageArray m_aPlayerEspionage;  // 0x0
};

} // namespace GameCore::AI
