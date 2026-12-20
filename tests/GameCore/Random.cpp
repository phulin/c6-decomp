#include <memory>
#include "GameCore/Random.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void expect(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void expect_state(const GameCore::Random& random, std::uint32_t seed, std::uint32_t calls,
                  std::uint32_t resets, std::uint32_t locks, std::uint8_t sync) {
    expect(random.GetSeed() == seed, "unexpected random seed");
    expect(random.GetCallCount() == calls, "unexpected random call count");
    expect(random.GetResetCount() == resets, "unexpected random reset count");
    expect(random.locks == locks, "unexpected random lock count");
    expect(random.sync == sync, "unexpected random sync byte");
}

void lifetime() {
    bool destroyed = false;
    struct Stream : GameCore::Random {
        bool& flag;
        explicit Stream(bool& flag) : flag(flag) {}
        ~Stream() override { flag = true; }
    };
    {
        std::unique_ptr<GameCore::Random> stream = std::make_unique<Stream>(destroyed);
        stream->Reset(123);
        stream->Lock();
        stream->Uninitialize();
        expect_state(*stream, 123, 0, 2, 1, 0);
        expect(!destroyed, "uninitialize leaves stream alive");
    }
    expect(destroyed, "virtual random deletion");
}

void construction_and_counters() {
    constexpr auto max = std::numeric_limits<std::uint32_t>::max();
    GameCore::Random random;
    expect_state(random, 0, 0, 1, 0, 0);
    expect_state(GameCore::Random(false), 0, 0, 0, 0, 0);
    expect_state(GameCore::Random(true), 0, 0, 0, 0, 0);
    random.seed = 17;
    random.calls = 2;
    random.resets = max;
    random.locks = max;
    random.sync = 255;

    const GameCore::Random copy(random);
    expect_state(copy, 17, 2, max, 0, 255);
    GameCore::Random assigned;
    assigned = random;
    expect_state(assigned, 17, 2, max, max, 255);
    assigned.calls = 4;
    assigned.resets = 5;
    assigned.sync = 6;
    expect(copy == assigned, "equality must compare seeds only");

    random.Lock();
    random.Unlock();
    expect_state(random, 17, 2, max, 0, 255);
    random.Lock();
    random.Lock();
    random.Unlock();
    random.Reset(24);
    expect_state(random, 24, 2, 0, 1, 255);
    expect(random != copy, "different seeds compared equal");
    random.Reseed(25);
    expect_state(random, 25, 2, 1, 1, 255);
    random.Initialize(26);
    expect_state(random, 26, 0, 0, 0, 255);
    random.SetSynchronous(true);
    expect_state(random, 26, 0, 0, 0, 1);
    random.SetSynchronous(false);
    expect_state(random, 26, 0, 0, 0, 0);
}

void random_values() {
    GameCore::Random random;
    random.calls = std::numeric_limits<std::uint32_t>::max();
    random.Lock();
    Simulation::ScopedRandom seeded(0xffffffff);
    expect(seeded.GetSeed() == 0xffffffff && seeded.Get(65535) == 48696 &&
           seeded.GetSeed() == 0xbe39e1cc, "nonzero scoped seed");
    seeded.Reset(0x80000001);
    expect(seeded.GetSeed() == 0x80000001 && seeded.Get(65535) == 49605 &&
           seeded.GetSeed() == 0xc1c67ea6, "reset replaces the full scoped seed");
    Simulation::ScopedRandom scoped(0);

    struct Draw {
        std::uint16_t bound;
        std::uint16_t value;
        std::uint32_t seed;
    };
    constexpr std::array draws = {
        Draw{0, 0, 12345},
        Draw{1, 0, 3554416254},
        Draw{65535, 42755, 2802067423},
        Draw{65535, 54884, 3596950572},
        Draw{2, 0, 229283573},
        Draw{10, 7, 3256818826},
    };

    std::uint32_t count = 0;
    for (const auto& draw : draws) {
        expect(random.Get(draw.bound) == draw.value, "unexpected random draw");
        expect_state(random, draw.seed, count, 1, 1, 0);
        expect(scoped.Get(draw.bound) == draw.value, "unexpected scoped random draw");
        expect(scoped.seed == draw.seed, "unexpected scoped random seed");
        ++count;
    }
}

void serialization() {
    GameCore::Random random;
    random.seed = 0x12345678;
    random.calls = 0x87654321;
    random.resets = 0x80706050;
    random.locks = 7;
    random.sync = 255;

    const std::string expected(
        "\x01\x00\x00\x00\x78\x56\x34\x12\x21\x43\x65\x87\x50\x60\x70\x80\xff\x00", 18);
    std::ostringstream output;
    random.Write(output);
    expect(output.str() == expected, "serialized random bytes differ");

    auto with_suffix = expected + "suffix";
    with_suffix[0] = '\x45';
    with_suffix[3] = '\x80';
    std::istringstream input(with_suffix);
    GameCore::Random loaded;
    loaded.locks = 13;
    loaded.Read(input);
    expect(input.tellg() == 18 && input.peek() == 's', "random read consumed the suffix");
    expect_state(loaded, 0x12345678, 0x87654321, 0x80706050, 13, 255);

    std::ostringstream encoded;
    expect(&(encoded << loaded) == &encoded && encoded.str() == expected,
           "binary writer returns its stream and canonicalizes the version");
    auto legacy = expected;
    legacy[17] = '\x80';
    legacy.append("\x02\0\0\0\xfe\xff\xff\xff\x11\x22\x33\x44", 12);
    std::istringstream records(legacy + expected + "tail");
    expect(&(records >> loaded) == &records && records.tellg() == 30,
           "noncanonical legacy flag consumes both historical words");
    expect_state(loaded, 0x12345678, 0x87654321, 0x80706050, 13, 255);
    loaded.Read(records);
    expect(records.tellg() == 48 && records.peek() == 't', "next owner stays aligned");
    legacy[17] = 1;
    std::istringstream empty(legacy.substr(0, 18) + std::string(4, '\0') + "next");
    loaded.Read(empty);
    expect(empty.peek() == 'n', "empty legacy vector still consumes its size");

    for (std::size_t n = 0; n < legacy.size(); ++n) {
        std::istringstream invalid(legacy.substr(0, n));
        loaded.seed = 91;
        loaded.calls = 32;
        loaded.resets = 7;
        loaded.sync = 1;
        try {
            loaded.Read(invalid);
            throw std::runtime_error("accepted truncated random state");
        } catch (const std::invalid_argument&) {}
        expect_state(loaded, n >= 8 ? 0x12345678 : 0, n >= 12 ? 0x87654321 : 32,
                     n >= 16 ? 0x80706050 : 8, 13, n >= 17 ? 255 : 1);
    }
    std::istringstream huge(legacy.substr(0, 18) + std::string(4, '\xff'));
    try {
        loaded.Read(huge);
        throw std::runtime_error("accepted missing legacy items");
    } catch (const std::invalid_argument&) {}
}

std::string command(const std::string& line, std::array<GameCore::Random, 4>& streams) {
    std::istringstream input(line);
    std::ostringstream output;
    Simulation::random_command(input, output, streams);
    return output.str();
}

void protocol() {
    std::array<GameCore::Random, 4> streams;
    expect(command("10 3 0 9 8 7 6 255", streams) == "0 12345 1 1 0 0 0 \n",
           "retained draw must start from default state");
    expect(command("3 1 0 0 3 4 5 255", streams) == "0 0 3 4 6 255 0 \n",
           "injected lock command differs");
    expect(command("10 1 65536 9 8 7 6 5", streams) == "0 12345 4 4 6 255 0 \n",
           "retained draw or bound narrowing differs");
    expect(command("11 1 42 0 0 0 0 0", streams) == "0 42 4 5 6 255 0 \n",
           "retained reset command differs");
    expect(command("14 1 0 0 0 0 0 0", streams) == "0 42 4 5 5 255 0 \n",
           "retained unlock command differs");
    expect(command("13 1 0 0 0 0 0 0", streams) == "0 42 4 5 6 255 0 \n",
           "retained lock command differs");
    expect(command("12 1 31 0 0 0 0 0", streams) == "0 31 0 0 0 255 0 \n",
           "retained initialize command differs");
    expect_state(streams[0], 0, 0, 1, 0, 0);
    expect_state(streams[3], 12345, 1, 1, 0, 0);

    expect(command("5 2 0 305419896 2 3 4 255", streams) ==
               "0 305419896 2 3 4 255 18 01000000785634120200000003000000ff00\n",
           "write command differs");
    expect(command("6 2 20 0 0 0 17 0 04 00 00 FF ef cd ab 89 09 00 00 00 "
                   "08 00 00 00 FE 00 0c 0b", streams) == "0 2309737967 9 8 17 254 18 \n",
           "read command differs");
    expect(command("6 2 27 0 0 0 17 0 04 00 00 FF ef cd ab 89 09 00 00 00 "
                   "08 00 00 00 FE 01 01 00 00 00 aa bb cc dd ee", streams) ==
               "0 2309737967 9 8 17 254 26 \n", "legacy byte count excludes the suffix");

    constexpr std::array invalid_commands = {
        "10 1 0 0 0 0 0 256",
        "10 1 4294967296 0 0 0 0 0",
        "10 1 -1 0 0 0 0 0",
        "10 4 0 0 0 0 0 0",
        "10 1 0 0 0 0 0",
        "10 1 0 0 0 0 0 0 extra",
        "7 1 0 0 0 0 0 0",
        "6 1 17 0 0 0 0 0",
        "6 1 65 0 0 0 0 0",
        "6 1 18 0 0 0 0 0 0000",
        "6 1 18 0 0 0 0 0 00 gg",
        "6 1 18 0 0 0 0 0 00",
        "6 1 18 0 0 0 0 0 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 01",
        "6 1 18 0 0 0 0 0 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00",
    };
    for (const char* line : invalid_commands) {
        std::istringstream input(line);
        std::ostringstream output;
        bool rejected = false;
        try {
            Simulation::random_command(input, output, streams);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        expect(rejected, "accepted an invalid random command");
        expect(output.str().empty(), "invalid random command wrote output");
        expect_state(streams[1], 31, 0, 0, 0, 255);
    }
}

void callstack_and_history_stubs() {
    GameCore::Random a(false);
    a.Initialize(12345);
    GameCore::Random b(true);
    b.Initialize(67890);

    expect(!a.GetCallStackDebuggingEnabled(), "callstack debugging disabled by default");
    a.SetCallStackDebuggingEnabled(true);
    expect(!a.GetCallStackDebuggingEnabled(), "SetCallStackDebuggingEnabled is a release no-op");
    a.RecordCallStack();
    a.ClearCallstacks();
    expect_state(a, 12345, 0, 0, 0, 0);

    const auto& history_a = a.GetSeedHistory();
    const auto& history_b = b.GetSeedHistory();
    expect(history_a.empty() && history_a.size() == 0 && &history_a == &history_b,
           "GetSeedHistory returns a shared empty static vector");
}

} // namespace

int main() {
    try {
        lifetime();
        construction_and_counters();
        random_values();
        serialization();
        protocol();
        callstack_and_history_stubs();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2d48bb0 Random::toString
