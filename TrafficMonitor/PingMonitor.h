#pragma once
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>

// One bounded ICMP request at a time. Only the UI calls Configure and Stop.
class PingMonitor
{
public:
    using Probe = int (*)(const std::wstring&);
    explicit PingMonitor(Probe probe) : m_probe(probe) {}
    ~PingMonitor() { Stop(); }

    void Configure(const std::wstring& target, int seconds)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stopping || (target == m_target && seconds == m_seconds))
            return;
        m_target = target;
        m_seconds = seconds;
        m_delay = -1;
        ++m_generation;
        if (!m_target.empty() && !m_worker.joinable())
            m_worker = std::thread(&PingMonitor::Run, this);
        m_changed.notify_one();
    }

    int Delay() const { return m_delay.load(); }

    void Stop()
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_stopping = true;
        }
        m_changed.notify_one();
        if (m_worker.joinable())
            m_worker.join();
    }

private:
    void Run()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        while (!m_stopping)
        {
            m_changed.wait(lock, [this] { return m_stopping || !m_target.empty(); });
            if (m_stopping)
                break;
            const auto target = m_target;
            const auto generation = m_generation;
            const auto next = std::chrono::steady_clock::now() + std::chrono::seconds(m_seconds);
            lock.unlock();
            const int delay = m_probe(target);
            lock.lock();
            // A reply from before a target change or suspend is obsolete.
            if (generation != m_generation || m_stopping)
                continue;
            m_delay = delay;
            m_changed.wait_until(lock, next, [this, generation] {
                return m_stopping || generation != m_generation;
            });
        }
    }

    Probe m_probe;
    std::mutex m_mutex;
    std::condition_variable m_changed;
    std::wstring m_target;
    int m_seconds{ 0 };
    unsigned m_generation{ 0 };
    bool m_stopping{ false };
    std::atomic<int> m_delay{ -1 };
    std::thread m_worker;
};
