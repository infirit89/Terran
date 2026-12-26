#pragma once

#include <chrono>
#include <string>
#include <vector>

#ifdef TR_ENABLE_PROFILING
#    include <tracy/Tracy.hpp>
#endif
namespace Terran::Core {

struct ProfileResult final {
    std::string Name;
    double ElapsedTime;
};

class Profiler final {
public:
    Profiler() { }
    ~Profiler() { }

    std::vector<ProfileResult>& results()
    {
        return m_results;
    }

    void clear()
    {
        m_results.clear();
    }

    static Profiler& the()
    {
        static Profiler instance;
        return instance;
    }

private:
    std::vector<ProfileResult> m_results;
    friend class ProfileTimer;
};

class ProfileTimer final {
public:
    ProfileTimer(char const* name)
        : m_name(name)
    {
        m_start_point = std::chrono::high_resolution_clock::now();
    }

    ~ProfileTimer()
    {
        stop();
    }

private:
    void stop() const
    {
        auto end_point = std::chrono::high_resolution_clock::now();

        auto start = std::chrono::time_point_cast<std::chrono::microseconds>(m_start_point).time_since_epoch().count();
        auto end = std::chrono::time_point_cast<std::chrono::microseconds>(end_point).time_since_epoch().count();

        double millis = (end - start) * 0.001;

        ProfileResult result = { m_name, millis };

        Profiler::the().results().emplace_back(result);
    }

private:
    char const* m_name;
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start_point;
};

}

// #define TR_PROFILE_INTERNAL 0
// #if TR_PROFILE_INTERNAL
// #    define TR_PROFILE_FUNCN(name) ::TerranEngine::ProfileTimer timer##__LINE__(name)
// #    define TR_PROFILE_FUNC() TR_PROFILE_FUNCN(__func__)
#ifdef TR_ENABLE_PROFILING
#    define TR_PROFILE_MARK_FRAME() FrameMark
#    define TR_PROFILE_FUNC(...) ZoneScoped##__VA_OPT__(N(__VA_ARGS__))
#    define TR_PROFILE_SCOPE(...) TR_PROFILE_FUNC(__VA_ARGS__)
#    define TR_PROFILE_THREAD(...) tracy::SetThreadName(__VA_ARGS__)
#else
#    define TR_PROFILE_MARK_FRAME() \
        do {                        \
        } while (false)
#    define TR_PROFILE_FUNCN(name) \
        do {                       \
        } while (false)
#    define TR_PROFILE_FUNC() \
        do {                  \
        } while (false)
#    define TR_PROFILE_SCOPE(...) \
        do {                      \
        } while (false)
#    define TR_PROFILE_THREAD(...) \
        do {                       \
        } while (false)
#endif
