#include "GameCore/Context/Instance.hpp"
#include "GameplayDatabase_t.hpp"
#include "au/GameCore/Context/DatabaseValidation.cpp.h"

#include <vector>

namespace Testing {

// Database checks register themselves here. The shipped game has none left.
template<class T>
class UnitTest {
public:
    virtual ~UnitTest();
    virtual const char* GetName() const;
    virtual const char* GetFile() const;
    virtual int GetLine() const;
    virtual bool Run(T& subject) const;

    static std::vector<UnitTest*>& GetTests() {
        static std::vector<UnitTest*> ms_Instance;
        return ms_Instance;
    }
};

// The shipped game runs every test directly, without the filter and runner.
template<class T, class Filter, class Runner>
static bool RunTests(T subject, bool, Filter&, Runner&) {
    bool passed = true;
    for (UnitTest<T>* test : UnitTest<T>::GetTests()) passed &= test->Run(subject);
    return passed;
}

template<class T, class Runner>
static bool RunTests(T subject, bool verbose, Runner& run) {
    auto all = [](const UnitTest<T>&) { return true; };
    return RunTests(subject, verbose, all, run);
}

template<class T>
static bool RunTests(T subject, bool verbose) {
    auto run = [](const UnitTest<T>& test, T subject, bool) { return test.Run(subject); };
    return RunTests(subject, verbose, run);
}

} // namespace Testing

namespace GameCore::Context {

// Linux XP2 RVA 0x290c980
bool Instance::ValidateDatabase(Database::IDatabaseConnection1* database) const {
    return Testing::RunTests(GameplayDatabase_t(database), false);
}

} // namespace GameCore::Context
