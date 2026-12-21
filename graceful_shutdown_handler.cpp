#include <vector>
#include <atomic>
#include <csignal>
#include <iostream>

class GracefulShutdown {
private:
    // TODO: Declare inline static atomic flag (C++17)
    inline static std::atomic<bool> m_shutdown_flag {false};
    
public:
    GracefulShutdown() {
        // TODO: Reset flag to false
        m_shutdown_flag.store(false);
    }

    static void signal_handler(int signum) {
        // TODO: Set flag to true
        m_shutdown_flag.store(true);
    }

    void register_handler() {
        // TODO: Register SIGTERM to signal_handler
        std::signal(SIGTERM, signal_handler);
    }

    bool process(double value) {
        // TODO: If shutdown requested, return false. Otherwise true.
        return !m_shutdown_flag.load();
    }
};
