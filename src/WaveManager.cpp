#include "WaveManager.hpp"
#include "GameConfig.hpp"
#include <algorithm>
#include <array>

namespace {
    constexpr float kFirstSpawnDelay = 0.8f;   // seconds after pressing Start Wave

    // Bosses on the boss waves. Rows = map (by entrances: Forest 1, Desert 2, Devil 3).
    // Columns = wave 5, wave 10, wave 15, wave 20. Edit these numbers freely.
    const std::array<std::array<int, 4>, 3> kBossCount = {{
        {1, 1, 1, 1},   // Forest
        {1, 1, 1, 2},   // Desert
        {1, 1, 2, 3}    // Devil
    }};

    int BossesForWave(int entrances, int wave) {
        const std::size_t row = static_cast<std::size_t>(std::clamp(entrances, 1, 3) - 1);
        const std::size_t col = static_cast<std::size_t>(wave / 5 - 1);   // 5->0, 10->1, 15->2, 20->3
        return kBossCount[row][col];
    }

    // Which regular enemy is number i (0-based) in this wave? 0 = easy, 1 = medium.
    int NormalKind(int wave, int i) {
        const int n = i + 1;
        if (wave <= 2)  return 0;                       // all easy
        if (wave <= 5)  return (n % 4 == 0) ? 1 : 0;    // mostly easy, every 4th is medium
        if (wave <= 8)  return (n % 2 == 0) ? 1 : 0;    // half and half
        if (wave <= 10) return (n % 3 == 0) ? 0 : 1;    // mostly medium
        if (wave <= 15) return (n % 5 == 0) ? 0 : 1;    // mostly medium, every 5th is easy
        return 1;                                       // 16-20: medium
    }
}

void WaveManager::Reset(int entranceCount) {
    m_entrances = std::max(1, entranceCount);
    m_phase = Phase::WAITING;
    m_wave = 0;
    m_queue.clear();
    m_next = 0;
    m_timer = 0.0f;
}

void WaveManager::StartNextWave() {
    if (!CanStartWave()) return;   

    ++m_wave;
    m_phase = Phase::RUNNING;
    m_queue.clear();
    m_next = 0;

    const int normals = std::min(4 + m_wave, 18);
    const float scale = 1.0f + 0.06f * static_cast<float>(m_wave - 1);

    for (int i = 0; i < normals; ++i)
        m_queue.push_back({NormalKind(m_wave, i), i % m_entrances, scale});

    if (m_wave % 5 == 0) {
        
        const int bosses = BossesForWave(m_entrances, m_wave);
        for (int b = 0; b < bosses; ++b)
            m_queue.push_back({2, b % m_entrances, scale});
    } else if (m_wave >= 16) {
        // Waves 16-19: medium enemies plus a single boss
        m_queue.push_back({2, normals % m_entrances, scale});
    }

    m_timer = kFirstSpawnDelay;
    m_interval = std::max(0.6f, 1.4f - 0.04f * static_cast<float>(m_wave));
}

void WaveManager::Update(float dt, std::vector<SpawnRequest>& out) {
    if (m_phase != Phase::RUNNING) return;

    m_timer -= dt;
    while (m_next < m_queue.size() && m_timer <= 0.0f) {
        out.push_back(m_queue[m_next++]);
        m_timer += m_interval;
    }
}

void WaveManager::FinishWave() {
    m_phase = Phase::WAITING;
}