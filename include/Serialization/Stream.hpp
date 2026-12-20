#pragma once

#include "fastdelegate/FastDelegate.hpp"

#include <cstdint>
#include <iosfwd>
#include <span>
#include <type_traits>

namespace Platform { class MemoryBuffer; }
namespace GameCore::AI::BehaviorTree { enum class DataTypes : int; }
namespace GameCore::City::Operations::Types { enum class TypeHash : int; }
namespace GameCore::Shared { class GameSummaryRepository; }

namespace GameCore::Reporting::Notification { struct Manager; }
namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace GameCore::AI { struct ValueManager; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::CityOperations { struct Codec; }
namespace Simulation::UnitCommands { struct Codec; }
namespace Simulation::Map { struct Stream; }

namespace Serialization {

template<class T>
concept StreamPrimitive = std::is_same_v<T, bool> || std::is_same_v<T, char> ||
    std::is_same_v<T, unsigned char> || std::is_same_v<T, short> ||
    std::is_same_v<T, unsigned short> || std::is_same_v<T, int> ||
    std::is_same_v<T, unsigned int> || std::is_same_v<T, long> ||
    std::is_same_v<T, float> || std::is_same_v<T, double>;

// Only these raw words bypass the catalog-specific insertion overloads.
// Defer the nested type lookup until the repository definition is available.
template<class T, class Repository = GameCore::Shared::GameSummaryRepository>
concept StreamWord = std::is_same_v<T, GameCore::AI::BehaviorTree::DataTypes> ||
    std::is_same_v<T, GameCore::City::Operations::Types::TypeHash> ||
    std::is_same_v<T, typename Repository::CollectionType>;

// Definition tables and live owners are borrowed throughout each record.
class IStream {
public:
    std::istream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
    const Simulation::CityTransfer::World* cities = nullptr;
    const Simulation::Map::Stream* map = nullptr;
    GameCore::Reporting::Notification::Manager* notifications = nullptr;
    const Simulation::Modifiers::Events::ObjectStream* objects = nullptr;

    struct ReadRequest {
        using Callback = fastdelegate::FastDelegate1<Platform::MemoryBuffer&, void>;
        static constexpr std::size_t START_AT_CURRENT_OFFSET = 0xffffffffu;
        std::size_t m_uiStart;
        std::size_t m_uiSize;
        std::size_t m_uiAlignment;
        Callback m_Callback;

        ReadRequest(std::size_t size, std::size_t alignment);
    };

    // Borrowed virtual operations. The byte stream is synchronous by default.
    struct Service {
        virtual std::size_t GetSize() const = 0;
        virtual std::size_t GetOffset() const = 0;
        virtual void Read(const ReadRequest&, void*, std::size_t) = 0;
        virtual void Block() = 0;
    };
    Service* service = nullptr;
    const Simulation::CityOperations::Codec* city_operations = nullptr;
    const Simulation::UnitCommands::Codec* unit_commands = nullptr;

    std::size_t GetSizeLeft() const;
    template<StreamPrimitive T>
    IStream& operator>>(T&);
    void ReadObject(int&);
    void ReadObject(unsigned int&);
    void ReadObject(bool&);
    void ReadObject(short&);
    void ReadObject(float&);
    void ReadObject(unsigned char&);
    void ReadObject(unsigned short&);
    void ReadObject(long&);
    void ReadObject(char&);
    void ReadObject(double&);
};

class OStream {
public:
    std::ostream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
    const Simulation::Map::Stream* map = nullptr;
    const Simulation::Modifiers::Events::ObjectStream* objects = nullptr;

    struct Service {
        virtual int Write(const void*, std::size_t) = 0;
    };
    Service* service = nullptr;
    const Simulation::CityOperations::Codec* city_operations = nullptr;
    const Simulation::UnitCommands::Codec* unit_commands = nullptr;

    // Linux XP2 RVA 0x2a46d30
    ~OStream() = default;

    template<StreamPrimitive T>
    OStream& operator<<(const T&);

    template<StreamWord T>
    // Linux XP2 RVA 0x26c4a00 0x285e9c0 0x2d3c9f0
    OStream& operator<<(const T& value) {
        WriteObject(static_cast<std::underlying_type_t<T>>(value));
        return *this;
    }

    void WriteObject(const int&);
    void WriteObject(const unsigned int&);
    void WriteObject(const bool&);
    void WriteObject(const short&);
    void WriteObject(const float&);
    void WriteObject(const unsigned char&);
    void WriteObject(const unsigned short&);
    void WriteObject(const long&);
    void WriteObject(const char&);
    void WriteObject(const double&);
};

} // namespace Serialization
