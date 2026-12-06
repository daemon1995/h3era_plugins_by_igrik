#pragma once
#include <cstdint>

// Independent cosmetic/AI streams. Small ranges retain the native CRT sequence.
struct PluginRNG
{
  private:
    uint32_t seed = 123456;
    uint32_t next32() { return seed = seed * 214013u + 2531011u; }
  public:
    void srand(uint32_t value) { seed = value; }
    int next()
    {
        return (next32() >> 16) & 0x7FFF;
    }
    int range(int low, int high)
    {
        if (high <= low)
            return low;
        const uint64_t span = static_cast<uint64_t>(static_cast<int64_t>(high) - low) + 1;
        if (span <= 32768)
            return static_cast<int>(static_cast<int64_t>(low) + static_cast<int64_t>(next() % span));
        // A 15-bit draw cannot cover a wider range. Reject the biased tail.
        const uint64_t limit = (uint64_t(1) << 32) / span * span;
        uint32_t value;
        do
            value = next32();
        while (value >= limit);
        return static_cast<int>(static_cast<int64_t>(low) + static_cast<int64_t>(value % span));
    }
};

// Shared by animations and the deterministic battle intro, never by music.
inline PluginRNG &CombatVisualRng()
{
    static thread_local PluginRNG rng;
    return rng;
}
// A decision probe must not affect later probes or the gameplay RNG.
class PluginRngScope
{
    PluginRNG &rng;
    PluginRNG previous;
  public:
    PluginRngScope(PluginRNG &stream, uint32_t seed) : rng(stream), previous(stream) { rng.srand(seed); }
    ~PluginRngScope() { rng = previous; }
    PluginRngScope(const PluginRngScope &) = delete;
    PluginRngScope &operator=(const PluginRngScope &) = delete;
};

inline uint32_t CombatAiSeed(uint32_t battleSeed, uint32_t round, uint32_t side,
                             uint32_t stack, uint32_t waitPhase, uint32_t purpose)
{
    uint32_t value = battleSeed ^ purpose;
    const uint32_t fields[] = {round, side, stack, waitPhase};
    for (uint32_t field : fields)
        value = (value ^ field) * 16777619u;
    return value;
}

// A caller using seed == -1 requests the default. Do not depend on process time
// or unrelated adventure-map RNG calls when the same saved battle is loaded.
inline uint32_t CombatDefaultSeed(uint32_t position)
{
    const uint32_t value = position * 0x9E3779B9u + 0x85EBCA6Bu;
    return (value ^ (value >> 16)) & 0x7FFFFFFFu;
}
