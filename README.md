# 🦋 Circle Map — Quasiperiodic Chaos & Mode Locking

> "A circle that breathes — the border between order and chaos, where frequencies fall in love."

```
θ_{n+1} = θ_n + Ω - (K/2π)·sin(2πθ_n)   (mod 1)
```

## What is this?

**Circle Map** is a discrete dynamical system that models synchronization and mode-locking — the phenomenon where a driven oscillator locks onto rational ratios of the driving frequency.

This is the same mathematics behind:
- **Arnold Tongues** — parameter regions where mode-locking occurs
- **Devil's Staircase** — hierarchical locked states in frequency space
- **Josephson junction** dynamics
- **Phase-locked loops** in electronics

## The Chaos Route

```
Quasiperiodic (Ω irrational) → Mode Lock (Ω = p/q) → Chaos (K > K_∞)
         ↑                           |
         └────── Feigenbaum-style ───┘
           period-doubling in angle space
```

## Visual Output

```
┌─────────────────────────────────────────────────┐
│  Arnold Tongue Parameter Space                   │
│  x = Ω (driving frequency)                       │
│  y = K (nonlinearity)  → 0.92                    │
│  Bright = mode-locked, dark = quasiperiodic/chaos│
├─────────────────────────────────────────────────┤
│  [ω=0.3]   [ω=0.5]    [ω=φ-1]                   │
│  orbit arc  orbit arc  golden ratio orbit       │
│  return map  return map  return map              │
├─────────────────────────────────────────────────┤
│  Bifurcation diagram (Ω=φ-1=0.618...)             │
│  Rotation number vs K                           │
└─────────────────────────────────────────────────┘
```

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
./circle_map
```

## Key Phenomena

### Arnold Tongues
When Ω ≈ p/q (rational), the system mode-locks. The **tongue** is the parameter region where p:q locking occurs. Tongues widen as K increases — the classic Arnold tongue structure.

### Golden Ratio Special Case
Ω = φ-1 = 0.618034... (conjugate of golden ratio) shows extraordinary robustness against chaos. Even at high K, some orbits remain quasiperiodic.

### Mode Lock Detection
Check if rotation number ρ ≈ m/n for small m,n. If |ρ - m/n| < ε, the system is mode-locked.

## Parameters

- **Ω** (omega): Driving frequency ratio. 0.0–1.0. Rational values → mode lock, irrational → quasiperiodic/chaos.
- **K** (kappa): Nonlinearity strength. 0 = linear rotation, π = full chaos. K_c ≈ 0.9719... is the chaos onset.

## Algorithm

```cpp
float circle_map(float theta, float omega, float k) {
    theta += omega - (k / (2*PI)) * sin(2*PI*theta);
    return fmod(theta, 1.0f);
}
```

Then compute **rotation number** (winding number):
```
ρ = lim_{n→∞} (1/n) * Σ (θ_{k+1} - θ_k) mod 1
```

## Files

```
circle_map.cpp   — Main simulation + SDL2 visualization
CMakeLists.txt   — Build configuration
README.md        — This file
```

## Compile without SDL2 (headless)

```bash
g++ -O3 -std=c++17 -DHEADLESS circle_map.cpp -o circle_map
# generates text output instead of graphics
```

## Related

- [Logistic Map](https://github.com/kuuila/daily-2026-06-07-logistic) — Period-doubling route to chaos
- [Henon-Heiles](https://github.com/kuuila/daily-2026-05-30-henon-heiles) — 2D chaotic Hamiltonian
- [Rikitake](https://github.com/kuuila/daily-2026-05-29-rikitake) — Geodynamo chaos

---

🦋 *The butterfly's wing doesn't just cause storms — it selects which storms can exist.*